# Panel 272, compiler-engineer (read `00-shared.md` first)

Your copy: `/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/272-compiler-engineer/` (00-shared.md
§ Rules says how to make it and your compiler: **stage 3, `./heroes`, never the seed's compiler alone**,
its `--version` reading `sources 0d8e35f037428249` before anything is judged with it; a route you build
is compiled the same way to its own stage 3, whose key your route's runs name). Your ceiling is the
compiler's cost and soundness
(design.md §1.1, §1.7, Part 5, and §1.12); your veto stands on soundness: a route that can link a
program against something other than the member it binds, publish an omission a transient cause made,
or tell a false cause, is refused. Your report:
`/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/panel-272/docs/panel/272-reports/compiler-engineer.md`,
written as you go. Never print a credential; no paid run.

## 1. Read (line numbers at `792b884f2`, `grep -n` and `sed -n` while this brief was written)

- `compiler/cli/layer.hero` (767 lines by `wc -l`, **300 of code by the layout rule, the ceiling**):
  `archive` :75 (its key :93-95, `deps.vouched` :99, served :101-102), `compiled` :138 (each member's
  `-c -MD`, `layer_refused.of(toolchain.run_clang(...))` :155, the rows and `alone_needs` after it),
  `stood.held` :185 (its `since`, `stood.now()`, read at :140, after the one `-M` at :92; 00-shared.md
  question 19), `publish` :195; the tests :340 (every member in the archive, `:413`, inside `if
  !link_flags.msvc` at `:371`), :620 (a runtime whose `hero_time.c` disagrees with its header is refused;
  its comment at :616-619 still says *which a build tells as the compiler's*, read against
  `layer_reach.hero:92-93`, which tells it as the machine's), :662 (panel 266's R2 shapes).
- `compiler/cli/layer_refused.hero` (181 lines, 102 of code): `CODE` :50, `of` :57, `told` :70.
- `compiler/cli/layer_reach.hero` (533 lines, 291 of code): `for_build` :73, the Swift floor :80-86,
  the branch :89-98, `whole_layer_linked` :296, the whole link's test :356.
- `compiler/cli/layer_link.hero` (262 lines, 205 of code): `told` :52, `unbuilt` :158, `why_unbuilt`
  :173 (*"... the object this target builds of it ... defines it nowhere"*, :188).
- `compiler/cli/whose.hero` (361 lines, **300 of code**): `layer_link.told` asked first at :143-153,
  told as the author's (`authors`, :272).
- `compiler/cli/reached_each.hero` (`of_members` :61, one `clang -M` over every member),
  `compiler/cli/opening.hero` (`covers` :253), `compiler/cli/deps.hero` (`vouched` :237),
  `compiler/cli/stood.hero` (`now` :139, `held` :151; defect 3129), `compiler/cli/frozen.hero`
  (defects 3110 and 3124), `compiler/cli/clang_asked.hero` (:149-162: `crashed` against `clang`),
  `compiler/cli/toolchain.hero` (`run_clang` :184, `asked_of_clang` :202), `compiler/cli/layer_swift.hero`
  (`compiled` :186), `compiler/cli/swift_floor.hero`, `compiler/cli/told_failure.hero`,
  `compiler/cli/runtime_refused.hero`.
- Panel 266's stage C as you built it then: `tar -xJf docs/panel/266-reports/evidence.tar.xz -C <your
  copy>/build/ p266-compiler-engineer/build/p266-ce/route-c.diff
  p266-compiler-engineer/build/p266-ce/transient/bin/clang` (the fake `clang` that fails one member's
  `-c` as a full disk would, while a marker stands; its marker path names the old copy, so edit it).
  The diff does not apply here (`git apply --check`: `layer.hero:140`, `layer_link.hero:25`).

## 2. Build the route you would adopt, in your copy, far enough that the numbers are real

(b′) with (g), or (b′) on today's one archive with the holes closed otherwise, or another you find; the
shared brief's routes. A route that does not build is not adopted (the skill, § 3c). Then run, each with
its exit codes written into its output file:

1. **The control and the planted shapes**, under your base (stage 3 of the tree, `./heroes`) and your route, the
   clock program and the printing program of the shared brief, and the blind seat's `printers.hero`
   (`/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/272-blind/inputs/printers.hero`): the
   tree's runtime; a copy with `#error` appended to `platform/hero_printing.c`; a copy cut at 65,536
   bytes (`head -c 65536`); a `termios.h` holding `#error` on `CPATH` (refuses `hero_serial`).
2. **Hole 1**: a header a member reads changed between the build's `-M` and that member's `-c`, then
   restored (a probe that writes it at the right moment; say how you made the window), then a warm build
   of a program that needs the member: is the omission published, and is it served after the restore?
   Under today's `stood.held` and under your route.
3. **Hole 2**: a full disk at the telling: the fake `clang` failing the refused member's re-ask the way
   your telling asks it. And **a cause outside the key that lasts across both runs**: the fake `clang`
   failing both `-c` and `-fsyntax-only` of one member while a marker stands; then the marker removed:
   is the omission served afterwards, and what does a program that needs the member read?
4. **Hole 3**: `layer.hero:620`'s planted `hero_time.c` (conflicting types) as a runtime copy: what each
   program reads, at what exit, and whether any word blames the machine for the project's text. Which
   test stays red on which target, the MSVC one included (`layer.hero:371`), when the tree's own member
   does not compile, and what would have to be added (panel 266's condition 3, about 10 lines then).
   Two guards stand that this item must weigh (00-shared.md § The project's guards): **the `runtime`
   suite's Rule 7** (`tests/harness/layer_compiles.hero`, defects 3130 and 3219), every member compiled
   alone at `-std=gnu11 -D_USE_MATH_DEFINES -D_CRT_SECURE_NO_WARNINGS -fsyntax-only` on every CI leg,
   Windows' among them, red on any refusal, its compile-alone half green on all four at `295ffb2a1`
   (the macOS 11.0 half, defect 3219, landed after that commit); and `layer.hero:340`'s
   `linked_program`, whose `archive(...).must()` (:223-228) runs on MSVC too, so today it is red there as
   well, and under your route it passes. What is left is the gap between Rule 7's words and the build's
   (00-shared.md question 15), and a member `-c` refuses that `-fsyntax-only` accepts (question 16).
5. **(g)'s cost**: lines added and removed under `compiler/` (`git diff --stat`), each touched module's
   count by the layout rule (`./heroes run tests/harness/main.hero -- ./heroes layout <file>`; the
   rule is `tests/harness/suite_layout.hero:1263-1278`, an awk of it in
   `panel-272/build/p272-prep/code_lines.awk`); `layer.hero` and `whose.hero` have no line to give.
   The warm and the cold build of the clock program, today's against your route, none refused, one
   refused at compile time and one at preprocessing (the *never warm* shape): `/usr/bin/time -p`, best
   of 5, the first discarded, the load (`uptime`) and `real` against `user`+`sys` written beside each;
   where the ratio says the run waited, the number is a count, said so.
6. **The swap shape** (your condition 4 of panel 266: `extern "swap.h" link "swap"` whose `libswap.a`,
   in a folder the platform's link searches by itself, defines a name only the left-out member defines):
   the ffi-pragmatist runs its linker half in Linux arm64 with C alone. If your route builds, run the
   whole shape under it yourself in Linux arm64 (`heroes-linux-arm64:latest`, your copy mounted, your
   compiler built inside as stage 3 from your copy's seed, its `--version` reading your route's key
   beside the tree's, never the seed's compiler alone; write in the container's `/usr/local/lib`,
   never this Mac's): does it print the library's value at exit 0, and what refuses it?
7. **A Swift member** `swiftc` refuses (a planted error in a copy's Swift member a program reaches, on
   this Mac): what your route does with it, and what `why_unbuilt`'s Swift branch would tell.
8. **Variant B of the blind seat's task 1**, if your route builds: from a folder holding `runtime/` (a
   copy whose `platform/hero_printing.c` is cut at 65,536 bytes) and a copy of the blind area's
   `printers.hero`, run `HEROES_RUNTIME=runtime <your compiler> build printers.hero -o printers`, and
   keep its stderr verbatim and its exit status **in your own copy**, at
   `/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/272-compiler-engineer/build/p272-ce/blind-B-printers.err`
   and `blind-B-printers.status` (the status alone, a number), naming both paths in your report: nothing
   is written in `panel-272` but your report (00-shared.md § Rules), which this item said otherwise until
   the critic's first pass. Variant A, the tree's own output for that run, is
   `272-blind/inputs/build-output-A.txt` (exit 2). The coordinator reads the two files from your copy and
   writes B into the blind area (`272-blind/runner/tools/fill.sh`, which refuses a stderr naming
   `/Users/`, `/home/`, `.claude`, `worktree` or `panel`; variant A names none, `grep -c -E` 0: say in
   your report whether yours does); you never touch that area.

## 3. Verdict

Section, cost by file and pass (lexer, parser, checker, IR, emitter, `compiler/cli/`), whether it fits
one person, needed for self-hosting, your conditions, and one falsifiable prediction with the milestone
at which it becomes checkable. Say which of panel 266's vetoes your route answers and how, with the run
that shows it.
