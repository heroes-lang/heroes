# Panel 278, compiler-engineer (read `00-shared.md` first)

Your ceiling is design.md § 1.1, § 1.7 and Part 5, reached by grep; you veto a core construct or a breach of
the ceiling. Since 2026-11-22 the most robust solution wins (CLAUDE.md § Precedence): a cost you measure is
reported and weighed, never by itself a reason for a weaker route. Your copy is
`.claude/worktrees/278-compiler-engineer/` and your report `docs/panel/278-reports/compiler-engineer.md`
(00-shared § 4: the copy, the compiler whose key is the tree's, the bans).

## The four defects (00-shared § 3)

1. **3345, first route (0), then route (a) built.** What does it take for `ffi_callback_type` to propose
   `record <Name> tag <typedef>` where the pointee is a number or a struct, and a `typedef` of the program's own where
   it is `const` or a pointer? Is a `tag` over a number's `typedef` meant? `empty_record` says *"where the type is a
   number, `typedef uint32_t mask_t;`, no record holds it"*, and `tag uint8_t` builds and runs. Two messages beside
   it, both run: `tag int` is refused as *"C's `struct int`"* while `tag char` builds; and `ffi_type` on `@b: u8` ends
   *"where C hands a place to fill or to read, a group's record or a `ptr` names it"*, and a `ptr` over
   `unsigned char *` is refused at the next build. Then route (a), and what it gives that (0) does not.
   `compiler/emit/callback_variant.hero` (404 lines, `wc -l`) gives C a thunk of the header's own words where an
   integer's word differs. What does it take for a pointer: which modules of the seven (2,073 lines) move, how many
   lines, and does the emitted C of every program with no such callback stay the same, but for the line
   `hero_program_sources`? Then the shapes beside it: `const void *` and `qsort`, `char **`, a pointer result, two
   such parameters, a `typedef` of the pointer, a header's struct. State what route (b) costs over (a), and what (e)
   waits for in panel 261's R4.
2. **The question before the routes**: does § 13's *"follow the same rule"* already allow `ptr` there? Say where the
   checker or the emitter decided the contrary and whether a record holds the reason (grep `docs/panel/111-*`,
   `112-*`, `145-*`, `152-*`, `261-*`, 145 and 152 being the handle's). The clause has a second exception a callback
   refuses, `i16` against `int` (00-shared § 3): which of the two, if either, is the compiler's fault?
3. **3344: the note at `compiler/emit/c_spellings.hero:144`**, printed at three positions: an `@` parameter, a value
   parameter and a field (run at seven, 00-shared § 3). At the first no width builds on both, and the third has no
   call to convert at. The `size_t` note at line 159 gives the same advice. What should each say, and what should the
   counted array and the callback say, which print nothing on the width today? And route (f): what would it take for
   `build` and `test` to say that an accepted width holds on this platform alone, and has the language a place for a
   message that refuses nothing? A message's words move goldens: count them with the grep of
   `.claude/rules/verification.md` § The batch.
4. **`c_long`, route (b) of 3344**, priced as a type and as an alias resolved per target at the header's own
   line: what it does to `non_exhaustive`, to a value that meets an `i64`, and to a program that prints one.
5. **3346**: which commands start clang over a group today, read from the code and not from the table of
   00-shared § 3, whose rows are three shapes; and what feature 974 would change in a sentence that lists them.

## What you return

Your seat's structure (`.claude/agents/compiler-engineer.md`), one `verdict` for each defect, then
`## Commands`: each command that settled a claim, with its exit code. Before the synthesis you build the adopted
route in your copy and run its cases (`.claude/skills/panel/SKILL.md` step 3c).
