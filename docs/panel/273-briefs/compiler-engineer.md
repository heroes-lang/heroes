# Panel 273, compiler-engineer (read `00-shared.md` first)

Your copy: `/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/273-compiler-engineer/` (00-shared.md § Rules says
how to make it and your compiler, built from the seed in your copy, its `--version` reading `sources
7054be7c6f54261f` before anything is judged with it; a route you build is compiled the same way to its own stage,
whose key your route's runs name). Your ceiling is the compiler's cost and soundness (design.md §1.1, §1.7, Part 5,
and §1.12). **Your veto's ground** is CLAUDE.md § 4, *"Seats veto on soundness, and a veto is a refusal rather than a
price"* (CLAUDE.md:217); your agent file's own veto is narrower, a core construct or the ceiling
(`.claude/agents/compiler-engineer.md:27-28`), and this sitting asks the wider one of you (the critic's repair 17d). A
route is refused that can name a function whose frame is not live on the stack that ran out, read in the handler a
word or a record it cannot bound (a freed one, or a copy on a stack that is gone), or leave its state naming a call a C
jump abandoned. **The bar is stated against today's walk** (the critic's repair 11): the frame-record walk already
admits that *"a chain may name any word of that range, a record whose frame is gone or one no frame wrote"*
(`runtime/parts/stack.c:125-127`), bounded by the checks defect 3259's 16 run cases hold (`ls tests/golden/run | grep
-cE '^fixedbugs-3259-.*\.hero$'`, 16:23; among them
`fixedbugs-3259-a-stale-record-a-switch-names-in-a-reused-block-keeps-a-coroutines-bound`). Worded as *never*, the veto
would refuse that walk too. So say which bar you hold each route to, *never names a frame that is not live* or *names
no dead frame in a shape where today's walk names none*, why, and the run that shows where a route stands against it;
route (b)'s scan is the one the choice decides. Your report:
`/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/panel-273/docs/panel/273-reports/compiler-engineer.md`,
written as you go. Never print a credential; no paid run; scratch under `<your copy>/build/p273-ce/`, `TMPDIR` there.

## 1. Read (line numbers at `4ff91abde`, `grep -n` and `sed -n` while this brief was written)

- `runtime/parts/stack.c` (2,388 lines by `wc -l`): `hero_stack_blame_in` :1021-1054 and its `return first;` :1053;
  `hero_stack_up_through_c` :969-1010; `hero_stack_c_step` :893-922; `hero_stack_say_heroes_name` :547-594;
  `hero_stack_tell_exhausted` :1786-1798; `hero_stack_names` :1653 and `hero_stack_say_recursion` :1695; the POSIX
  handler from :1897, its dead-handle and null arms :2047-2076 and their comment :2031-2035; the alternate stack's
  size :2114; Windows' vectored handler :2215-2219; the thread-locals it reads, 00-shared.md.
- `runtime/parts/cfi.c` (665 lines): the doc :10-86, WHERE IT DOES NOT ANSWER :74-86; `hero_own_cfi_row` :574-596;
  `hero_cfi_row_in` :599-663; the objects :498-560.
- `runtime/parts/stack_check.c` (97 lines) :87; `runtime/parts/os.c` :598; `runtime/parts/symbols.c` (225 lines).
- The bracket of panel 271's R2: `compiler/emit/entered.hero` (214 lines; `held` :84, `brackets` :90, `opened` :108,
  `around` :117, `spawned` :122, the tests :146 and :181); `compiler/emit/heroes_call.hero:70-83`,
  `compiler/emit/ops.hero:172-174`, `compiler/emit/threads.hero:123`; `compiler/emit/unwind_scope.hero` `before_call`
  :264, `after_call` :272; `runtime/parts/alloc.c:167`, `:1454`, `:1640`, `:1657`; `runtime/parts/spawn.c:244-248`,
  `:508`, `:631`; `runtime/heroes_runtime.h:1134-1144`.
- Every call into C: `compiler/emit/extern_call.hero` (198 lines; the block :50, `before_call` :161, the call and
  its question :162, `after_call` :165); `compiler/emit/c_returned.hero` (51 lines; `asked` :45);
  `compiler/emit/stop_place.hero` (256 lines; `declared` :100-103, the library's copy on the stack).
- Panel 271's file § R2 (:288-320) and its compiler-engineer's report (`docs/panel/271-reports/compiler-engineer.md`,
  584 lines) on (T) through a function value; panel 156's file (R1 :126-131); defect 3321's case headers
  (`tests/golden/run/fixedbugs-3321-*.h`, 6 files by `ls | grep -c`).

## 2. Build the route you would adopt, in your copy, far enough that the numbers are real

Route (a), (b), (c), one nobody listed, or a combination (00-shared.md § The routes and question 5). A route that does
not build is not adopted (the skill, § 3c). If you compare two, build both. Then run, each with its exit codes written
into its output file under `build/p273-ce/`:

1. **The control and the defect's shape.** Copy `.claude/worktrees/panel-273/build/p273-prep/review-r3321/shapes/c-nocfi/`
   and the review's `build.sh` and `runn.sh` from the same folder into your copy (never run them in place; the copy is
   byte-identical to `r-3321-scratch/review/`, 00-shared.md § Where it comes from). In `273-compiler-engineer-arm64`
   (`heroes-linux-arm64:latest`) and `273-compiler-engineer-amd64` (`heroes-linux:latest`, `--platform
   linux/amd64`), each with your copy mounted and the compiler built inside from your copy's seed under the
   architecture's names (00-shared.md § Rules, *In a container*; every `./heroes` below is then
   `./heroes-s3-linux-<arch>` there): `c-nocfi` at `-O0` and `-O2`, 5 runs each, under the tree's runtime and under
   your route's. Beside it, the neighbours with a table (`a-x86-leaf` or `a-a64-lr`, `b-deep`, `d-fnmatch`, `e-null`):
   your route must not move what the walk already names; show it. **Their readings in the review are of two older
   runtimes** (the critic's repair 13), `dc5d1f4b1`'s and `619479345`'s: `b-deep` read `panic: stack exhausted in
   heroes_c` with both, on both architectures (`review-r3321/e5-shapes-amd64.txt` :9-16 and
   `e5-shapes-arm64-bdeep.txt` :1-8), under the climb's 16-frame limit since lifted (`stack.c:925-931`), and did not
   build in `e5-shapes-arm64.txt`'s run (:17, :22, :27, :32, `BUILD FAILED` at its `main.hero:5:15`). So run the
   control at `4ff91abde` first, every
   neighbour at both levels, and judge *not moved* against those readings, never against the review's.
2. **The existing cases**, under your route's compiler, on this Mac and in both containers:
   `./heroes run tests/harness/main.hero -- ./heroes run fixedbugs-3321`, then `fixedbugs-3322`, `fixedbugs-3323`
   and `fixedbugs-3244` (the third word narrows to the cases whose name holds it; zero matches exit 2); the same
   narrowed `emission`; `-- ./heroes runtime` (its rule on objects kept between calls refused `hero_cfi_objects`
   once, `cb7c6cc8a`'s body); and in each container `./heroes run tests/harness/msan.hero -- ./heroes fixedbugs-332`
   (usage at `tests/harness/msan.hero:78`). Write the count lines. **And the gate the map owes the files your route
   touches** (the critic's repair 9; `.claude/rules/verification.md`, the table's rows, read 16:23): a change under
   `compiler/emit/**` owes `emission`, `emit`, `determinism`, `wholes`, `descriptors` and `lldb`, plus what
   `compiler/**` owes, `canonical`, `layout`, `order`, `probe`, `records`, `seed` and `spec` and the compiler's own
   tests (`./heroes test compiler/main.hero`); a change under `runtime/**` owes `runtime` and `emission`, plus the
   form holding its cases. A route that changes the compiler's own C owes **the fixpoint** too: your stage 3's and
   stage 4's `--emit-c` of `compiler/main.hero` identical by `cmp`, as `4ff91abde`'s gate read it (`git log -1
   --format=%B 4ff91abde`, :6-7 and :24). Run the ones your route moves, on this Mac, and say which you left unrun and
   why. `compiler/emit/entered.hero`'s test at :181, *"the library's calls carry no bracket, and those through a value
   are its parameters"*, is the one that answers the day a route widens the bracket into the library.
3. **The robustness shapes**, 00-shared.md questions 6, 7, 8 and 15, each written as a run case shape in your copy
   (a header of its own, annotated): a `siglongjmp` out of C over the bracket and then the stack run out in a
   function with no table; the 16 watchdog cases narrowed (`-- ./heroes run watchdog`), defect 3325's among them, on
   both containers and under `msan.hero`; a `spawn`ed thread and a thread C starts; a callback nested inside the
   bracket; a C coroutine whose Heroes function calls C that switches to a second coroutine, whose C runs out, and
   what proves your record belongs to the stack that ran out (question 7, the critic's repair 7); and the generic,
   packaged and thunk names of question 15 (repair 10). Say for each what your route names and whether that
   function's frame was live.
4. **The `-O2` name** (question 2): one shape where the bracket's record and the walk would name different
   functions (`leaf` inlined into `down`). What your route says, and what the 3321 to 3323 cases' per-level
   expectations require (3323's `.expected` pins `.leaf` and `!panic at -O2:` `.down`).
5. **The price**:
   - lines added and removed (`git diff --stat`) under `compiler/` and `runtime/`, and each touched compiler module's
     count by the layout rule (`./heroes run tests/harness/main.hero -- ./heroes layout <file>`; `CEILING` is 300,
     declared at `tests/harness/suite_layout.hero:49` and valued at :50, `sed -n 46,51p`, 16:17; a file past it standing
     only by its row in that file's decided table);
   - the emitted C of one extern call, today's block against your route's, quoted; the number of sites your route
     writes in the compiler's own C (`./heroes build compiler/main.hero --emit-c -o build/p273-ce/self.c`, then
     `grep -o '<your bracket's text>' build/p273-ce/self.c | wc -l`) beside today's `hero_c_returned(&hero_here` count
     in the same file, counted the same way: `grep -c` counts lines, and the seed holds 149 lines but 150 occurrences
     (00-shared.md § What the tree holds; the critic's repair 8);
   - which blessed emissions move: `-- ./heroes emission` whole, under your route, its count line, and how many files
     of `tests/emission/` would be blessed again (00-shared.md: 1,132 of 1,614 hold an extern call);
   - **the compiler's own self-build**, before and after, under the shared clock (00-shared.md § Rules): first the
     noise floor, `heroes run tests/harness/latency.hero -- compare ./heroes <a byte copy of ./heroes> --clock all
     --runs N`, then `-- compare ./heroes <your route's compiler> --clock all --runs N`, N stated: **`--clock all`, not
     `build` alone** (the critic's repair 8), since a route that adds work to every call into C adds it inside the
     compiler's own binary, which `check` times without clang's share (`tests/harness/latency.hero:5`, `--clock
     check|build|corpus|all`); and beside it
     `/usr/bin/time -p ./heroes build compiler/main.hero -o build/p273-ce/x`, best of N, the first discarded, `uptime`
     `pmset -g batt` and `pmset -g therm` (00-shared.md § Rules, *A clock*), and `real` against `user` plus `sys`
     written beside each. Say which tree's `compiler/main.hero` each clock
     builds. A reading the ratio says waited is a count, said so (`.claude/rules/verification.md` § The latency
     ceiling's instrument: `compare` is the one comparison the rule admits as a breach).
6. **This Mac** (question 1 and 11): a Darwin form of the shape (00-shared.md: `shape.h`'s directives are ELF's),
   what the tree's runtime says today and what your route's says, `-O0` and `-O2`, 5 runs each.
7. **Your route's patch** (the coordinator's instruction of 16:26): the change you build is kept as
   `/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/panel-273/docs/panel/273-reports/compiler-engineer-route.patch`, so the
   lane that lands the repair starts from it instead of writing it again. Mark each new file of your route with `git -C
   <your copy> add -N <path>` (so the diff carries it), then `git -C <your copy> diff 4ff91abde -- .
   ':(exclude)seed/heroes.c' > <that path>`: the seed is left out, the landing lane regenerating it only where its
   two-stage build goes red (`.claude/rules/verification.md` § The batch), and `build/`, binaries and your scratch stay
   out by being untracked. Write it again after every change to the route, and in your report its `git apply --stat
   <patch>` and the key of the stage built from it. Two routes built, two patches, `compiler-engineer-route-<letter>.patch`.

## 3. Verdict

Section, cost by file and pass (lexer, parser, checker, IR, emitter, `compiler/cli/`, runtime), whether it fits one
person, needed for self-hosting, your conditions, and one falsifiable prediction with the milestone at which it
becomes checkable. Answer the defect's two objections in its notes with the run that shows it: the stale word of
route (b), and what route (c) changes of every frame no walk climbs. Say which of 00-shared.md's seventeen
questions your runs answered and which you leave unrun, and why.
