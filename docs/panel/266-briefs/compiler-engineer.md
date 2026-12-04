# Panel 266, compiler-engineer (read 00-shared.md first; rewritten 21:20 after the critic's first pass)

Your copy: `.claude/worktrees/p266-compiler-engineer/`. Your ceiling is the
compiler's cost and soundness (design.md §1.1, §1.7, Part 5); your veto stands
on soundness: a route that can link a program against a member that did not
compile, or tell a false cause, is refused.

1. Read `compiler/cli/layer.hero` (`compiled` :127, `run_clang` :143,
   `deps.vouched` :92, `reaches` :183, `publish` :96/:114/:173, the tests :333,
   :406 and :534), `compiler/cli/layer_reach.hero` (`for_build` :62, the error
   at :74-75, the test :332), `compiler/cli/layer_link.hero` whole (`unbuilt`,
   `why_unbuilt`), `compiler/cli/whose.hero`, `compiler/cli/runtime_refused.hero`
   and `compiler/cli/produce.hero` :146-152.
2. **Build the route you would adopt** in your copy far enough that the numbers
   are real, among (b), (c), (e), (h) or a mix, and run the shared brief's
   reproduction (planted `#error` in a copy of `hero_printing.c`,
   `HEROES_RUNTIME`), the control, and a program that DOES call a printing
   function: what each says, at what exit, and whether any word is a false
   cause (question 6: `why_unbuilt` on a member refused under (b)).
3. Question 2: under (b), the key that asks a refused member again once its
   header is fixed, installed or removed; build it or show why it cannot be.
   Question 4: the project's own bug under (b) (`layer.hero:534`'s contract).
4. Cost: lines added and removed in `compiler/`, any module past its ceiling
   (`./heroes run tests/harness/main.hero -- ./heroes layout <path>`), the
   tests of R6 that change and how; the warm build's time with one member
   refused against none only if the load is under 10 when you time it (best of
   3, the first discarded, `/usr/bin/time -p`).
5. Verdict, conditions, prediction.
