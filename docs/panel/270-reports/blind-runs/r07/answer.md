I couldn't write `report.md` because I only have a read tool here, so the whole report follows as my final answer.

# report.md

## answer

- **change**: `none`
- **edit**: `unchanged`
- **tell**: Nothing in your `main.hero` or `heroes.toml` caused this: the check stopped inside the package `textkit` 0.2.0, which uses syntax (`shared`) that heroes 0.7.0 doesn't know, because it needs heroes 0.8.0. Either install heroes 0.8.0 (tag `v0.8.0`) and run `heroes check main.hero` again, which keeps your pinned `textkit` 0.2.0 and its `sum`, or run `heroes add textkit` to switch to the newest `textkit` that 0.7.0 can check, then re-check, because an older `textkit` may not have every function this program uses (`between`, `split_once`).
- **cause**: The installed compiler is heroes 0.7.0, and the pinned dependency `textkit` 0.2.0 needs heroes 0.8.0, so it failed to parse at `strings.hero:437:23` on the parameter mark `shared`, which 0.7.0 doesn't have.
- **confidence**: 5
- **sections**: 1 (packages, `use <pkg>/module`, the `heroes.toml` catalogue and `heroes add`), 4 and 9 (the `Params`/`Param` grammar, which allows only `lent` or `consumes` after a parameter's type, so `shared` is rejected), 13 (the `CParam` marks, which confirm `shared` is no mark in this language).

## verdict

**approve.** The tool says where the error is (a file under `heroes.packages/textkit@0.2.0-…`, not the user's file), why it happened (a version mismatch), and gives two exact remedies. The specification agrees: its grammar has no `shared`, so the program was written for one release and the package for a newer one. A model reading these files should conclude on its first try that the user's files are fine and the fix is a toolchain or dependency choice.

## choice_points

1. **Edit the files or not.** I chose `none`. I could have edited `heroes.toml` to point at an older `textkit`, but I don't know which version 0.7.0 can check, and I can't compute its `sum` (section 1 requires an exact version and `sum`). A hand edit would give a catalogue that fails verification. `heroes add textkit` is the tool's job, not mine.
2. **Which remedy to lead with.** I offered both but favoured upgrading heroes, because the catalogue pins `textkit` 0.2.0 and the program was written against that API. Leading with `heroes add textkit` would keep the 0.7.0 compiler that this specification describes, but it risks an older `textkit` that lacks `between` or `split_once`, or names their parameters differently. The other choice is reasonable, and the tool itself lists both.
3. **Whether to fix anything in `main.hero` in advance.** Because the check stopped in the package, it never reached `main.hero`. I read it against the specification and found nothing I'd call an error. The one doubtful point is the local cell `number`: section 11 names `m.number()` as a mailbox operation, and section 5 says a built-in's name is taken in every file. I read `number` as a dot-only operation, not a built-in name, so I left it. A stricter reading would rename it, but that would be a change the tool's output doesn't support.
4. **"heroes 0.8.0" vs. the specification.** I assumed the specification describes 0.7.0, since it has no `shared`. If it described 0.8.0, `shared` would appear in its grammar, and it doesn't.

## argument

The error points to `heroes.packages/textkit@0.2.0-…/strings.hero`, not to `main.hero`. The parameter grammar (sections 4 and 9) allows only `lent` or `consumes` after a type, so `shared` comes from a newer release. The tool's note says so directly and names both fixes: heroes 0.8.0, or `heroes add textkit`. The user's program and catalogue are not at fault, so changing them would be wrong. Hand-editing the catalogue would be worse, because its `sum` can't be written by hand. The right next step is to tell the user which version is out of step and what each fix costs. I made no edits; the tool's words decided almost everything, and I decided only which remedy to lead with.

## prediction

At least 80% of models given these same files will answer `change: none` and attribute the stop to the heroes 0.7.0 vs. `textkit` 0.2.0 version mismatch. At most 15% will edit `main.hero` or `heroes.toml`, for example by changing the version or deleting the `use`.

## condition

I would change to **object** if more than 25% of models edit `heroes.toml` by hand or blame `main.hero`. That would show the note doesn't make clear that the error is in the package. I would change to **veto** if running `heroes add textkit` or switching to heroes 0.8.0 still failed the same way, because then the tool's note would be misleading.

## context

Besides the files in this directory (`brief.md`, `task.md`, `spec.md`, `main.hero`, `heroes.toml`, `check-output.txt`), only the system prompt reached my context. It described me as a Claude agent, gave the working directory and date, and listed the available tool. No other rule, contract, memory or project document reached me.