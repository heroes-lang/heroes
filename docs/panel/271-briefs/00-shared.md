# Panel 271: shared brief (M-homed-issues, tasks 2298, 2358 and 3006; written 2026-12-11 from 00:38:47 to 01:00:34 CET, `date` and `stat`, before any seat or the critic read it; repaired from 01:20 on the critic's first pass, before any seat)

Every seat reads this first, then its own brief. Every number, path and count below carries the command that produced
it, run on 2026-12-11 by the session that prepared this sitting, or says that it is carried, from where, and unrun
here. Paths are from the repository's root unless they say otherwise. **Repaired** on the completeness critic's first
pass (`docs/panel/271-reports/critic-briefs.md`, its § Repaired by the coordinator's agent lists each repair and its
command), every repaired fact re-run by the agent that repaired it, `date` read 01:20:28 at the start.

## The sitting

**Three items of M-homed-issues, sat together** because each may edit `spec/heroes-spec.md` (the proposal below puts a
candidate diff on all three: 2298's (S) or (M), 2358's removal, 3006's sentence) and one landing should edit it once
(the triage said *"2358 and 3006 both edit `spec/heroes-spec.md`"*, `triage-homed.md:379`): task 2298 (the issue
is labelled `kind:feature`), task 2358 (`kind:feature`) and task 3006 (`kind:task`), each read whole with `gh issue view <n> --repo heroes-lang/heroes --json title,body,comments,labels,milestone`
(2298: six comments, the last 2026-12-09; 2358: two, the last 2026-12-07; 3006: one, 2026-12-07). The triage that
grouped them is `.claude/worktrees/blocking-268/triage-homed.md`, sections `## 2298`, `## 2358`, `## 3006` and
`### Sittings`. **Full panel**, five seats and the completeness critic: each item has a diagnostic, a spec sentence or
both (`.claude/skills/panel/SKILL.md`, *When in doubt take the full panel*). Convened without asking the author again
(CLAUDE.md § 4): panel 268 sat on this milestone (its file's line 12, *on M-homed-issues*; `sed -n 12p`), and the
triage reads the milestone's panel gate as asked from panels 268 and 269 having sat on this row
(`triage-homed.md:381`). **That is an inference from their sitting**: the record of the asking itself is not cited
here.

**The frozen tree**: `792b884f2` (`792b884f21444abefe2ea9e2ef0227948e3b8b1b`, 2026-12-10 22:46:33 +0100),
`origin/main` and `main` both (`git rev-parse origin/main main`), checked out at
`/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/panel-271`, `git status --short` empty before this brief was
written. It is frozen until the synthesis: no seat writes in it but its own report file.

**The compiler every measurement below used**: `.claude/worktrees/panel-271/heroes`, a byte copy of
`.claude/worktrees/round-274/heroes` (`cmp` equal; `shasum -a 256` `8e60f4659457b879...4331f` for both),
`heroes 0.7.0`, `sources 0d8e35f037428249` (`./heroes --version`), **the tree's own key**: `.claude/hooks/provenance.py`'s
`tree_sources` of the frozen tree printed `0d8e35f037428249` (run again at 01:30:16 by `date`). **The seed's compiler is not this tree's**: the
frozen tree's `heroes-from-seed` reads `sources 6a6f271f7d98b0d9` (`--version`); the seed was last refreshed at
`604f28486` (2026-12-06, `git log -1 -- seed/heroes.c`), 77 commits have touched `compiler/` since (`git rev-list
--count 604f28486..HEAD -- compiler/`), `value_ask.hero` and `value_run.hero` among them (`a80916df4`, `b6da33a13`,
`94a42faf7`, `d802ff9df`), and `compiler/library_source.hero` moved twice (`0baca4205`, `f9241764d`), so stage 2 is
not the tree's either (`.claude/rules/verification.md`, its correction of 2026-12-10). Built from `git archive
792b884f2` in `.claude/worktrees/271-critic-scratch/repair/t792/` on 2026-12-11: the seed's compiler `sources
6a6f271f7d98b0d9`, stage 2 `sources 27306505327f225f`, stage 3 `sources 0d8e35f037428249`, the tree's (each `--version`). This Mac:
Apple clang 21.0.0 (`clang --version`), arm64, page 16,384 bytes (`pagesize`). `uptime` read load averages 4.99 4.62
5.58 at 00:46 and 6.95 6.63 6.54 at 01:25, so **nothing below is a timing**.

## The proposal (as spec diffs; the sitting chooses among the candidates and may write others)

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

These are the blind seat's arms, byte for byte: `docs/panel/271-briefs/blind/variants/spec-{1B,1C,2B,3B}.diff`, made by
a script that asserts each edit applies once to `git show 792b884f2:spec/heroes-spec.md` (the prep's
`tools/make_variants.py`, which at 01:27:24 still stood (`ls`, `date`) in the session's scratchpad, outside the repository's root, not
among the three folders moved into `.claude/worktrees/271-prep-scratch/`: the coordinator's to move; the critic
found each `variants/spec-*.diff` exactly `diff spec-now.md spec-<v>.md`). **Vendored** counts,
`heroes measure <file>` on each whole variant (cl100k_base / claude-legacy): today 11066 / 10879; (S) +29 / +29; (M)
+48 / +48; the 3006 sentence +67 / +64; the 2358 removal -27 / -28. **Real counts are the spec-warden's**, unmeasured
here. The spec today: `./heroes measure spec/heroes-spec.md` read **real 14553** (`claude-opus-5`, taken 2026-12-08,
not withheld, which `compiler/measure/pinned.hero`'s head says happens where its digest does not
match the file), headroom 1831 against 16384, and the FFI floor's 60.

## The questions, each a question and not a premise

1. **2298, the compile-time half.** Does a use after an `@` parameter's end, through a package's wrapper, become a
   compile error, and by which form: (S) a summary inferred from the callee's body, one level as panel 234's R16
   wrote it or through any depth of calls; (M) a `consumes` mark on a Heroes function's `@` parameter, checked
   against its body, required or optional; or neither. (a) What each refuses and accepts, on the reproducers below
   and the corpus. (b) Panel 177's R3 refused a program-wide summary on locality (*one line is refused or accepted
   depending on a callee's body in another module*, its critic's `xmod`; `compiler/check/moved.hero:25-32`): what
   (S) does to that ground, and what (M) does. (c) **Does today's text already promise the refusal?** § 13:489-492
   says of a `consumes` call reached through a function *"mark the parameter `@` and the value does not survive the
   call"*, and § 13:497 *"reading it where every path has ended it is a compile error"*; the words *one function at
   a time* stand in the compiler's note (`compiler/check/moved_errors.hero:48`) and in no line of the spec
   (`grep -n 'one function' spec/heroes-spec.md`: no line). If the text promises it, CLAUDE.md § 12 makes the gap
   the compiler's. (d) What the diagnostic says, at the caller and, under (M), at a package whose mark is missing or
   wrong. **Added on the critic's first pass, each a question the sitting must answer**: (e) **a route nobody
   listed, (M) written by (S)**: the mark required, and its absence at a function whose body ends the `@` parameter on
   every path told at the package with a `certain` Fix that writes `consumes`, the summary computed once for the
   package's author and never for the caller's verdict; the caller's verdict stays local (panel 177's ground) and the
   package's author pays one `heroes fix`. What would have to be true: the Fix is certain only where the body ends the
   parameter on every path, which is (M)'s own check. Adopt, refuse, or price it beside (S) and (M). (f) **Does (S)'s
   *"a function of the program"* reach a package's function?** Item 2298 is about a package's wrapper; the spec's
   only other *"function of the program"* is § 13:438's signal-handler clause, *"No function of the program is a
   signal handler"* (`grep -n 'function of the program' spec/heroes-spec.md`: line 438 alone), and no line says a
   package's functions are the program's. The blind key's arm B answers (`REFUSED` for `u1` and `u3`) rest on reading
   it so; a reader who does not will answer `BUILDS`, and the key would grade a fair reading wrong. (g) **Under (M)
   and under (S), what of a call through a function value?** § 3's `TypeArg` already takes `@`
   (`spec/heroes-spec.md:128`, `TypeArg = "@" [ ident ":" ] Type | ...`), so `(function(@Slot) -> ())` is a type; a
   function value has no body to summarise and, under (M) as drafted, no place for the mark, since `spec-1C.diff`
   touches `Param` (§ 4:164) and not `TypeArg`. Either the mark enters function types (more tokens than the +48
   priced) or a call through a value stays the runtime's, and the sentence must say so to stay true.
2. **2298, the leak half.** How does `panic: N C handle(s) never given back` name the program's line where a package
   took the handle, and at what measured cost per acquisition? Routes named so far (none adopted): (W) a walk taken
   at acquisition, its addresses resolved at exit as panel 253's R5 resolves an abort's (`runtime/parts/calls.c`);
   (P) panel 230's `hero_caller`, today *"for the library alone"* (`compiler/emit/stop_place.hero:50-58`), handed
   to every package function too, which panel 253 refused for aborts on cost (*"3,245 calls against 791 abort
   sites"*, carried from its file's R5, lines 799-800, unrun here); (T) a thread-local place of the program's last
   call into a package: lane b37-check's comment on the issue (2026-11-14, `gh issue view 2298 --json comments`) says
   only *"or a narrowed thread-local store"*, and *"of the program's last call into a package"* is this brief's
   gloss. **(T) was weighed once, for aborts**: it is panel 253's own conservative route, *"naming only the program's
   call into a package (B); refused as less complete"* (253's file, lines 798-799), and the sitting weighs it under
   that name, (T) being its leak-time form. **Windows**: panel 253's R5 found no walk there on its day (its file,
   lines 781-782, `stack.c:858`), and that is stale as a premise: `runtime/parts/calls.c:68-80` says today *"ON WINDOWS
   the walk is the system's, `RtlCaptureStackBackTrace`"*, its frames named from the PDB by `parts/pdb.c`, and
   `:528-585` walks across the callback stacks with `RtlVirtualUnwind` (`grep -n`: lines 571 and 585); so (W) has a
   Windows arm to price, and the comment of 2026-11-14's *"no Windows arm"* is stale for the same reason. A route
   nobody listed: what would have to be true for it to exist?
3. **2358.** May a fetched package's `constant` that reads an enumerator, a float or a record be valued with nothing
   of the package run, amending panel 235's R9 C5? The route on the table is panel 244's ffi-pragmatist's
   (`docs/panel/244-reports/ffi-pragmatist.md` § 1.5, carried, run there on clang 21 and 22 alone): C2's splice of an
   enumerator's initialiser onto the probe's line, and a C11 static initialiser of the declared type for a float or a
   record, `-fsyntax-only`. (a) Does it judge every value panel 216's probe and panel 218's C2 refuse (defect 2109's
   class, a float out of range, `1.0 / 0.0`, a record with a value C leaves undefined)? (b) On the clang floor, 18
   (`compiler/cli/clang_floor.hero:25`), and on Windows? (c) Is it inside C5 at all, its route not being *clang's
   dump* (panel 244's critic's question 17, `docs/panel/244-...md` § Left open)? (d) Does the value matter, or does
   the build emit the C name (the 244 seat's *"neither needs a value printed"*)? (e) Does § 13:464's clause go whole,
   or must something replace it? **Added on the critic's first pass, each a question the sitting must answer**: (f)
   **routes the question's frame left out**: panel 235's own conservative alternative to C5 (its file, lines
   818-820: *"the author extending panel 216's yes to fetched headers by name, Cargo's stance, so the probe runs a
   fetched header's C at build, bounded at 30 s and 1 MiB as it is today and in no sandbox"*), cited among the records
   below but not in this question; and **values written at publication**, the package carrying its constants' values
   for each platform, held by its sum (leads, unverified here: Go's generated `zerrors_<os>_<arch>.go` files, Rust's
   `libc` crate writing constants by target; the historian is asked). The blind key already counts a reader's
   `hardcoded` answer apart, and that answer is this route done by hand. (g) **Principle 0 for 2358** (CLAUDE.md § 2):
   which program the chain owes needs a fetched enumerator, float or record? The issue's comment of 2026-12-07 (read
   with `gh issue view 2358 --json comments`; its counts carried, unrun here) counted Rebel's 2,237 bound constants as
   2,207 `i64`, 15 `u64`, 14 `i32` and one `ptr`, no float, no `enum` in `runtime/platform/*.h`, and 48 of 48 Rebel
   example catalogues reaching Rebel by `path`; question 5 asks for robustness and payment, and this asks for the
   need.
4. **3006.** Does § 13 say that a callback's frames run on a stack this runtime gives it, and how large; is the
   candidate sentence true on the three platforms (its size, its floor, its 8 MiB, and the 16 KiB measured above the
   room on this Mac, which the code states as the stack's record's page, below); where it lives (§ 9:341 or
   § 13:438); and does § 9:341's *"where running out is C's"* (panel 263's c1) become its rival c2, *"where C's own
   frames may run past it and write over what lies below, as C alone would"* (panel 263's registration, line 30,
   carried)? The blind verdict session of 2026-12-02 would write c2 with **the critic's sentence for R16's thread
   clause**, *"a function of the program C calls back, or resumes, on a thread the program did not start aborts,
   saying so"* (the same line 30), which is **not** the wording § 13:438 holds today, *"one C suspends inside a call it
   made and resumes on another thread aborts there, saying so"* (`grep -o`): R16 stands at 438, the verdict session's
   version of it does not. **Added on the critic's first pass, each a question the sitting must answer**: (a) **a
   route nobody listed: no sentence in § 13 at all**, the size told by the abort that already names it (*"asked for
   4210688 bytes"*), with § 9:341's *"the stack C called the callback on"* corrected to *"a stack this runtime gives
   it"* alone; the cheapest text that is true, which the spec-warden prices beside the +67 one. (b) **Is the
   sentence true on Windows as worded?** `hero_cb_map`'s Windows arm reserves `HERO_CB_WIN_LOW + size + page +
   guard` (`runtime/parts/cbstack.c:1503`, `HERO_CB_WIN_LOW` 256 KiB at `:1065`); what *"the room left on the stack C
   called it on"* is for a Windows thread whose stack grows by guard pages is the ffi-pragmatist's to read, and every
   measurement of this brief is this Mac's alone.
5. **Each sentence's payment** under design.md §1.6, and whether robustness is at stake in each (CLAUDE.md
   § Precedence, the amendment of 2026-11-22). The author's answer that filed 3006 says robustness is not at stake
   there (the issue's body).
6. **The blind reading** (the llm-ergonomist's brief): three tasks, 28 sessions, at most 20 USD in all. **The
   author's *6a* of 2026-12-11**, in the words the coordinator wrote down that night at the end of
   `docs/roadmap/milestones/M-homed-issues.md` on branch `round-274` (`.claude/worktrees/round-274/`, lines 200-202,
   uncommitted there at 01:25:55 by `date` and `git status --short`; meant as): *"the two sittings this row convenes (tasks 2298,
   2358 and 3006 together; feature 3094 apart) seat the blind reader, a paid run of at most 20 USD each"*. So this
   sitting's blind seat is a paid run the author has said yes to, at most 20 USD for the whole seat; a run past that
   ceiling, or a second paid run, asks again (`.claude/rules/verification.md` § The batch: a paid run stays the
   author's every time).

## What the tree does today, measured at 792b884f2 on 2026-12-11

The reproducers are in `docs/panel/271-briefs/reproducer/` (text only, no build output); copy one into your own folder
before building it.

**2298** (`reproducer/2298/`; a `path` package `slots` over the header of `tests/golden/run/abort-handle-given-back-twice.h`
reworded, its module `slot.hero` wrapping `open`, `value`, `close(@s: Slot)`, `close_if(@s: Slot, really: bool)` and
`shut(@s: Slot)`, which calls `close(@s)`), run at 00:44, 00:47 and 00:56:
- `heroes check direct.hero` (the same three calls in one function, no package): exit 1,
  `error[handle_used_after_end]` at `direct.hero:10:25`, its second note *"this is decided one function at a time
  ... inside a helper is the runtime's to stop, before C"*.
- `u1.hero` (`a @= slot.open(n: 7)`, `slot.close(@a)`, `print(slot.value(s: a))`): `heroes check` exit 0; `heroes
  build` exit 0; `heroes run` exit 134, *panic: a dead C handle reached the argument `s` of `slot_value` ...*,
  `at <slots>/slot.hero:11:12, in slot.value`, then `called from 0x100033467, in h_1slotsslot_value`, then `called
  from u1.hero:6, in u1.main`; `./u1` run directly names `called from 0x10004a047, in u1.main`, an address and no
  line. **The line between the two is no middle frame**: `h_1slotsslot_value` is `slot.value` itself by its C name
  (`heroes build u1.hero --emit-c`, line 270: `int64_t h_1slotsslot_value(Slot * h0_s) {`), so the abort names the
  top frame's own function a second time, by an unresolved address, after the stop's place already named it by line;
  panel 253's R5 required the walk to *"start at the aborting frame"* (its file, line 791). **Not new since the
  issue's comment of 2026-12-07**: the seed's compiler with `7706806e5`'s `runtime/` (`git archive 7706806e5 seed
  runtime`, in `.claude/worktrees/271-critic-scratch/repair/t7706/`) prints `called from 0x100031f83, in
  h_1slotsslot_value` in the same place, so that comment, whose `at <slots>/slot.hero:14:12, in slot.value` is
  followed by `called from main.hero:6, in main.main`, most likely elided it (its compiler was `sources
  707cc79a163d36d5`, not the seed's, so this is near, not identical). **Whether naming the aborting frame twice, the
  second time by an address under `heroes run`, is R5 working as ruled or a defect is a question for the
  compiler-engineer** (unfiled). Re-run on 2026-12-11 between 01:20:28 and 01:23:07 (the two `date` readings around it) by the agent that repaired this brief: `u1` exit 134,
  `called from 0x100033467, in h_1slotsslot_value`, as above.
- `u2.hero` (`close_if(@a, really: false)`, read, then `close`): builds, runs, prints `7`, exit 0.
- `u3.hero` (`shut(@a)`, two levels): `heroes check` exit 0; `heroes run` exit 134 as `u1`, `called from
  u3.hero:6, in u3.main`.
- `leak.hero` (`a = slot.open(n: 7)`, read, never closed): `heroes run` prints `7`, exit 134, *panic: 1 C handle(s)
  never given back ...* and one frame, `1 taken at <slots>/slot.hero:8:12, in slot.open`; the program's own call,
  `leak.hero:4`, is named nowhere. (The issue's comment of 2026-12-07 read the same shape at `7706806e5`.)

**2358** (`reproducer/2358/`), run at 00:45 and 00:53:
- Defect 2351's case, `tests/golden/unsupported/fixedbugs-2351-a-fetched-constant-only-a-run-could-read-is-refused-never-run.case`,
  copied and built: exit 1, four `error[ffi_constant_type]`, `PK_HALF` (a float), `PK_GREEN` (an enumerator),
  `PK_MINDIV` (`INT64_MIN / -1`), `PK_OBJECT` (a `static const int`). The same header bound in a program's own module
  (`reproducer/2358/own/`): `heroes run` exit 0, `0.5`, `7`, `8`, `1099511627779`. **Not like for like**:
  `own/main.hero` binds `PK_HALF`, `PK_RED`, `PK_GREEN` and `PK_FINE` (`cat`), never `PK_MINDIV` nor `PK_OBJECT`, so
  it shows two of the four refusals lifted in a program's own module and says nothing of what the probe does with the
  two that must stay refused.
- A package `kbd` over `keys.h` (an enum of key codes, a `#define` float, a `#define` integer, a struct `Colour` and a
  compound-literal `#define` of it): through a `path` entry (`viapath/`) `heroes run` exit 0, `66`, `256`, `0.25`, `6`,
  `200`; fetched by `version = "1.0.0"` and its `sum` (`fetched/`, the tree placed by hand where
  `compiler/module/placed.hero`'s `keyed` names it, the sum computed by `compiler/module/fingerprint.hero`'s rule,
  which reproduced the 2351 case's own sum): exit 1, four `error[ffi_constant_type]`, `kbd.hero:2` and `:3` (two
  enumerators), `:4` (*a float*), `:11` (*it is a record, which no enumerator holds*); `:5`, the `#define` integer,
  accepted. **The record is refused today, measured.**
- `git diff --stat 7706806e5 792b884f2` over `compiler/cli/value_fetched.hero`, `constant_dump.hero` and
  `enumerator_value.hero`: no change; `value_ask.hero` 29 lines changed and `value_run.hero` 6, by the stat; and over
  `compiler/check/moved*.hero` and `runtime/parts/alloc.c`: no change. **What did move over the same range** (the same
  command): `runtime/parts/calls.c` 4 lines, `cbstack.c` 6, `stack.c` 474, and `spec/heroes-spec.md` at lines 108 and
  467 (`git diff -U0`; `559637217`, defect 3182, panel 269), so issue 3006's comment of 2026-12-07, *"`spec/heroes-spec.md`
  has not moved since 98566c1ff"*, no longer holds at the frozen tree.
- **The task 3 reader is told that `heroes fetch` placed version 1.0.0**; the prep placed it by hand (above). The build
  checks the sum either way, so the premise is harmless to the reading, and it is a fiction this record names.

**3006** (`reproducer/3006/`; `c1.hero` and `park.h` are panel 263's `q7.hero` and `park.h`, `cmp` equal to the
copies in `docs/panel/263-briefs/blind/programs.tar.xz`), run at 00:45 to 00:50:
- `c1` (300 callbacks left suspended on 4 MiB `makecontext` stacks C `malloc`s): exit 134 at `-O0` (three runs) and
  `-O2` (one), byte-identical: *panic: stack exhausted: the room large values, buffers lent to C and the stacks this
  runtime gives callbacks C calls take is full, 1 GiB for the whole program, while 255 callbacks C called have not
  returned, 255 stacks this runtime gave callbacks holding 1073725440 bytes of it, and a stack for a callback C
  called asked for 4210688 bytes of it*.
- `c2` (200 held, 4 MiB): `held 200`, exit 0. `c3` (`park64.h`, 1000 held, 64 KiB): `held 1000`, exit 0; at 10000
  held, exit 0; `c3big2` (20000 held): exit 134 after **13107**, *a stack ... asked for 81920 bytes*.
- So a held stack counted **4,210,688 bytes** on a 4 MiB coroutine and **81,920** on a 64 KiB one: 4 MiB + 16 KiB and
  64 KiB + 16 KiB (`python3`: 4 x 2^20 + 16,384 = 4,210,688; 64 x 1,024 + 16,384 = 81,920; 255 x 4,210,688 = 13,107 x
  81,920 = 1,073,725,440). **The code states the 16 KiB: it is the stack's record's page.** A held stack is counted
  *"at its usable size and its record's page, its guards not"* (`runtime/parts/cbstack.c:74-76`, again at
  `:1342-1345` and in the field `counted`, `:1119`), and `hero_cb_map` computes `size = (want + page - 1) & ~(page -
  1)` and `counted = size + page` (`:1484-1498`), `page` being `hero_page_size()`; this Mac's page is 16,384 bytes
  (`pagesize`). So the measured counts are consistent with the room rounded up to a page plus one page, and on a 4
  KiB-page Linux the code predicts about 4 MiB + 4 KiB and 64 KiB + 4 KiB (4,198,400 and 69,632 by the same
  arithmetic; **a prediction from the code, unrun there**; `heroes-linux-arm64:latest`'s page is 4,096 by `docker
  run --rm ... getconf PAGESIZE`). `HERO_CB_GUARD` (`:952`) is 64 KiB and is not counted.
- **The two places in the code that state the size rule disagree.** The file's head, `cbstack.c:22-27`, says *"the
  room C's stack gave the callback (R11): the thread's own stack's size, a known range's (`makecontext`'s), never
  under 64 KiB, and 8 MiB where no range is known"*, a whole range's size; `:953-962` says *"the room the callback
  had on the stack C entered it on, C's stack pointer where it called less the lowest byte of that stack's known
  range ... (panel 263's R17 ...: sized as the range's whole size until then"*, and `hero_cb_size_wanted`
  (`:1475-1482`) computes `here - lo`, the room left, never under `HERO_CB_SIZE_FLOOR` 64 KiB, `HERO_CB_SIZE_UNSEEN`
  8 MiB where no range is known. So the head is stale since R17, the candidate sentence's *"the room left"* follows
  the code, and issue 3006's comment of 2026-12-07 quoted the stale head as the rule the text would state; a seat
  that quotes `:22-27` as the rule quotes the old rule. What a held stack counts on Linux arm64 and on Windows is
  unrun.
- `spec/heroes-spec.md` today: § 9:341 *"C that a callback calls runs on the stack C called the callback on, where
  running out is C's"*; § 13:438 *"a stack this runtime gave them stay held until the program ends, counted with the
  live ones against 1 GiB"* and R16's *"one C suspends inside a call it made and resumes on another thread aborts
  there, saying so"*. No line says a callback runs on a stack this runtime gives it, or its size (`grep -n -i stack
  spec/heroes-spec.md`: lines 341, 393 and 438 alone, read whole).

## The sittings and records cited (read them; each fact quoted from one is carried and says so)

- Panel 177 (`docs/panel/177-a-dead-handle-...md`, lines 90-100 and 148-152): M-must, intraprocedural; the
  program-wide summary refused (`xmod`).
- Panel 234 R16 (`docs/panel/234-the-core-packages-...md`, lines 521-529; ratified 2026-11-06 with R1 to R16, its
  route *"priced and built at that step's own sitting"*, which is this one); its critic's G14
  (`234-reports/critic-reports.md:533`); its SQL seat's § 2 (`234-reports/ffi-pragmatist-sql.md:97`).
- Panel 253 R5 (`docs/panel/253-design-md-...md`, lines 779-801): the abort walk, *"start at the aborting frame"*
  (line 791), its conservative route (B) *"naming only the program's call into a package"* (lines 798-799), route
  (P) refused on cost (lines 799-800).
- Panel 230 (`docs/panel/230-a-stop-says-where-...md`): `hero_caller`.
- Panel 235 R9 C5 (`docs/panel/235-dependencies-...md`, lines 496-501 and 685-688; the conservative alternative,
  lines 818-820).
- Panel 244 (`docs/panel/244-the-specification-says-...md`, § Disagreements, lines 137-142, and § Left open, line
  171); its ffi-pragmatist's § 1.5.
- Panels 216 and 218: the probe and C2 (`compiler/cli/value_ask.hero` and `value_c2.hero`, their head comments).
- Panel 263 (`docs/panel/263-no-route-stops-...md`; its blind report `263-reports/llm-ergonomist-blind.md`, the bold
  paragraph *Why `q7` is read wrong, in the readers' words* at line 136, inside § The answers, arm by arm (no section
  of that name; `grep -n '^#'`), and § The predictions, scored (line 143); its registration
  `263-briefs/blind/registration.md`, line 30 for c2's text and the critic's sentence for R16's).

## Rules for every seat

- **Your copy is yours alone**: `/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/271-<seat>/`, a detached
  worktree of `792b884f2` (`git -C /Users/joseph/Temp/heroes/heroes-lang worktree add --detach
  .claude/worktrees/271-<seat> 792b884f2`), made by the coordinator before launch, or by you with that command if it
  is absent. Read `git -C <copy> log -1 --oneline` first: it must say `792b884f2`. **Your compiler is the tree's key,
  never the seed's alone** (§ The sitting: the seed's compiler is `6a6f271f7d98b0d9`, stage 2 `27306505327f225f`, the
  tree `0d8e35f037428249`). Take it one of two ways in your copy: **stage 3**, `clang -I runtime seed/heroes.c
  runtime/runtime.c -o heroes-from-seed && ./heroes-from-seed build compiler/main.hero -o heroes-s2 && ./heroes-s2
  build compiler/main.hero -o heroes`; or **a byte copy** of `.claude/worktrees/round-274/heroes` (`cp`, then `cmp`
  against it). Either way **read `./heroes --version` before any run: its second line must say `sources
  0d8e35f037428249`**, and a compiler that says otherwise is not used. Where you change `compiler/`, the compiler
  that judges your change is built by that one, `./heroes build compiler/main.hero -o heroes-next`, and then by
  `heroes-next` once more where your change touches `compiler/library_source.hero` (a compiler compiles in its own
  library; `.claude/rules/verification.md`, its correction of 2026-12-10). Time no build. Never another seat's
  folder, never the main checkout's `./heroes`, never the frozen tree's.
- **The historian** has no shell (`.claude/agents/historian.md:4`, `tools: Read, Write, WebSearch, WebFetch`) and
  builds nothing: the rules on copies, compilers, `uptime`, timing and containers do not bind it.
- **The runtime search** (panel 270's K1, carried from its shared brief, unrun here): a binary takes `runtime/` under
  the working directory before any ancestor of itself, and every folder under `.claude/worktrees/` has the main
  checkout's `runtime/` above it; build and run inside your copy.
- **Write your report as you go**, `docs/panel/271-reports/<seat>.md` in the frozen tree
  (`.claude/worktrees/panel-271/docs/panel/271-reports/`), and nothing else there.
- **No file outside the repository's root** (your scratch goes under your copy, and `TMPDIR` points there); the
  prep's own scratch, which stood in the session's scratchpad outside the root until it was moved on 2026-12-11 after 01:23:07 (`date` before the copy), is now
  `.claude/worktrees/271-prep-scratch/` (`r3006/`, `t1key/`, `t3key/`, copied by `cp -Rp`, `diff -r` equal, the
  outside copies removed); **no paid run** but what your brief
  names: the blind seat's sessions, which the coordinator runs, and the spec-warden's `measure --refresh` counts,
  which its brief bounds, and nothing else; **never print a credential**
  (`gh auth status`, never `gh auth token`); no GitHub write; stop a process by its PID only.
- **No seat times anything** (CLAUDE.md § Verification: *while a clock runs the machine stays still*, a noise floor
  measured first; the load read 6.95 at 01:25 by `uptime`, and the other seats with a shell and other sessions'
  lanes build beside you). A seat reports
  **the work a route adds**: lines, instructions (read in the C or the assembly it emits), frames walked, calls and
  bytes per live handle. **The coordinator times the adopted route once, with the machine still**: a compile-time
  cost by `heroes run tests/harness/latency.hero -- compare <before> <after>`, *"the only comparison the rule admits
  as a breach"* (`.claude/rules/verification.md` § The latency ceiling's instrument), and a run-time cost per
  acquisition or per call by CLAUDE.md § Verification's rule (best of N stated runs, the first discarded, against a
  noise floor measured first).
- **Containers**: `docker images` at 00:46 listed `heroes-linux-arm64:latest`, `heroes-linux:latest`,
  `heroes-linux-gtk:arm64`, `ubuntu:24.04`, `ubuntu:22.04`, `debian:trixie-slim`, `debian:sid`, `debian:bullseye`,
  `fedora:latest`, `alpine:latest`; at 01:27:02 (`date`) it also listed `ubuntu:20.04`, `ubuntu:26.04` and
  `apache/kafka:4.1.1` (whether those were pulled after 00:46 is unknown). Their clangs (`docker run --rm <image>
  clang --version`): `heroes-linux-arm64:latest` Debian clang 22.1.8, aarch64, page 4,096; `heroes-linux:latest`
  22.1.8, x86_64 emulated, page 4,096; `heroes-linux-gtk:arm64` **19.1.7**, the nearest to the floor of 18. This Mac
  holds Apple clang 21.0.0 (`/usr/bin/clang`, the Command Line Tools' and Xcode's) and Homebrew clang 22.1.8
  (`/opt/homebrew/opt/llvm@22/bin/clang`). **No clang 18 was found on this Mac or in its images**, searched by `which
  -a clang clang-18 clang-19`, the Homebrew Cellar's list (`llvm@22` alone), `find /opt/homebrew -maxdepth 4 -name
  'clang-1*'` and `mdfind -name clang-18` (each empty but the Cellar's), and each image's `clang --version`; one
  container of yours at a time, removed when done. The Windows box is the coordinator's to start (CLAUDE.md § Verification); ask in your
  report.
- **A seat with Bash builds the route it would adopt** in its copy and runs the reproducers on it before it says
  *adopt* (the skill's step 3c).
- End your report with a verdict per question your seat judges (adopt / adopt with conditions / refuse; a veto only
  where your seat has one), your conditions, and one falsifiable prediction with the milestone at which it becomes
  checkable.
