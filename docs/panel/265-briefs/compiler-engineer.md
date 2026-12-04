# Panel 265, compiler-engineer

Read `docs/panel/265-briefs/00-shared.md` first. Your input is the live
compiler, `compiler/` and `runtime/`, never the Rust bootstrap. Cite files
and lines, and say by which command each number was produced. Your report is
`docs/panel/265-reports/compiler-engineer.md`, written as you go.

## What you are asked

1. **Q-B, the claim, first, because the others lean on it.** design.md §1.11
   says the IR *stays clean and backend-agnostic*. Measure what is true today
   and say which of the shared brief's options the measurement supports:
   - **run the closure yourself** (`python3 -I
     docs/panel/265-reports/critic-closure.py .` is the critic's; read it
     before trusting it) and say what the four `emit/` modules the IR's
     modules reach through `checker` are asked: is that the IR depending on
     the emitter, or the checker depending on it with the IR downstream of the
     checker? `compiler/emit/key_pointer.hero`'s header says *a key reaching
     an address has no hash this backend can write*, and the checker asks it:
     say whether that is a refusal of the language grounded in what the C
     backend can write;
   - **what in the IR is shaped by C**, read and not counted alone. Starting
     lists: 23 lines naming clang in 13 files of `compiler/ir/`; the critic's
     144 lines in 24 of 37 files; `compiler/ir.hero:79`, `:90`, `:113`,
     `:139`. Which are comments about why, and which are decisions the IR
     takes because the emitter writes C: hoisted locals, one `goto` and label
     per block, a C type's layout asked of clang, slots and no phi (panel
     019)?
   - **the IR's second consumer**: `use ir` or `use ir/` lines stand in
     `cli/` too (the critic's report, § 4). What does `cli/` do with the IR
     that an emitter does not?
   - **each instrument the options name**, with what it costs, what it would
     prove, and what would still pass with the IR wrong: the `use`-chain
     shape (red today); `compiler/ir/verify.hero`; an interpreter of the
     printed IR (`--dump-ir`; `git ls-files 'tests/golden/ir/*' | wc -l`
     gives the cases there are) run against the binary. You are not asked to
     build any of them.

2. **Q-A, the falsifier, from the compiler's side.** For each candidate the
   shared brief lists, say whether it can be checked and by what: a program
   under `tests/golden/`, a measurement under `docs/measurements/`, or a fact
   of `compiler/` a command reads. Add one if the tree shows you one. Say also
   what would NOT make the refusal wrong and might be mistaken for it.

3. **Q-D, the neighbours.** For each of the four, from its own page and from
   the emitter: is it a second backend from the IR? **The tcc route in
   particular**: `M-standalone-compiler.md:50-52` reads that TinyCC lacks
   `__builtin_add_overflow` and `__builtin_classify_type`, and the emitter
   writes both (16 and 31 occurrences). Is compiling for tcc the same C
   through another compiler, or a second emission from the IR? And cproc,
   *needing QBE*, as row 91's candidate: QBE below a C compiler is not QBE
   below this IR; say whether the text can keep the two apart.

4. **Q-E, the earlier rulings that are yours.**
   - **Panel 019's mortgage** (`019:199-201`): with no QBE backend ever, is
     the slot form's reason gone, discharged, or unchanged?
   - **Panel 107's prediction**, scored at *M-qbe-backend close*: where is it
     scored now, and can it be scored today (`-fstack-usage` over the
     compiler's own functions is its instrument; a count is asked only if it
     is cheap and needs no build of your own, otherwise say it is unrun)?
   - **Feature 813**
     (`gh issue view 813 --repo heroes-lang/heroes --comments`). Two written
     homes disagree (the shared brief). You are not asked to price per-block
     scoping. Say which home is right: a sitting that touches emission, a
     repair with no ruling needed, or an answered question; and whether panel
     107's prediction and 813 are one question.

## What you are not asked

Whether QBE should be built: the author answered. A prototype of anything.

## Your veto

On soundness only: a text whose falsifier cannot be checked, or a restated
§1.11 sentence that is false of the compiler as it stands.
