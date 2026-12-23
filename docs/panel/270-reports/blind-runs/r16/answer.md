I couldn't write `report.md` because the only tool available to me here is Read, so the whole report follows as my answer.

# report.md

## answer

- **change**: `none`
- **edit**: `unchanged`
- **tell**: Your program isn't what failed: `textkit` 0.2.0 is written for heroes 0.8.0 (it uses the parameter mark `shared`), and your compiler is heroes 0.7.0, so install heroes 0.8.0 (tag `v0.8.0`) and run `heroes check main.hero` again. If you need to stay on 0.7.0, `heroes add textkit` will rewrite `heroes.toml` to the newest `textkit` that 0.7.0 checks, but that version may not have every function `main.hero` calls (`lines`, `trim`, `has_prefix`, `between`, `split_once`), so check again afterwards.
- **cause**: The compiler is version 0.7.0 and the package `textkit` 0.2.0 needs version 0.8.0, so it stopped at that package's own source (`strings.hero:437`), at the parameter mark `shared`, which 0.7.0 can't parse.
- **confidence**: 4
- **sections**: 1 (packages, `heroes.toml`, `heroes add`), 3 and 4 (the `TypeArg`/`Param` productions, where only `consumes` and `lent` may follow a type), 9 (`lent`)

## verdict

**approve**. This applies to the tool's output read together with the specification.

## choice_points

1. **Whether to edit at all.** The error is inside `heroes.packages/textkit@…/strings.hero`, which isn't one of the user's files.
   - I made no change.
   - One alternative was to rewrite `shared` as `lent` in the package, which is what the spec's grammar allows. That would edit code that is verified by its `sum`, and a later check would probably refuse it.
   - The other was to lower the `version` in `heroes.toml` by hand. I can't, because neither the spec nor the tool gives me an older version number or its `sum`.
2. **Which of the tool's two remedies to recommend first.**
   - I chose to upgrade the compiler, because `main.hero` was written against `textkit` 0.2.0's API.
   - Leading with `heroes add textkit` would move to an older package whose API the spec doesn't describe, and it could break the calls in `main.hero`.
   - I mention it as the second option.
3. **What `shared` means.** The spec doesn't define it; only `consumes` and `lent` appear there. I took the tool's note at its word: it's a later language's mark, not a typo in the package. If I had read it as a package bug, I would have told the user to report it upstream, which would be wrong.
4. **Whether `main.hero` has errors of its own that the check never reached.** I skimmed it and found none, but I didn't do a full check. I'm reporting only what stopped this check.

## argument

The specification doesn't mention compiler versions or a `shared` mark. Its grammar allows only `consumes` and `lent` after a parameter's type, so the spec alone would leave the error looking like a corrupt package. The tool's note settles it: it gives both versions, states the requirement, and names two concrete remedies, the tag `v0.8.0` and `heroes add textkit`. The error's location is inside `heroes.packages/`, and the spec says the catalogue verifies packages by `sum`. That tells me not to edit the package or `main.hero`. The only real judgement left was which remedy to put first. Upgrading keeps the package version the program was written for, so it's the safer advice. The texts lead to the right next step on the first try.

## prediction

At least 80% of models given these files will answer `change: none` and tell the user to upgrade to heroes 0.8.0 and/or run `heroes add textkit`. Fewer than 10% will edit `shared` to `lent` or edit `main.hero`.

## condition

I would change the verdict to object in either of two cases:
- More than 25% of models edit the package source, `main.hero`, or `heroes.toml`.
- Models routinely recommend `heroes add textkit` alone and then break `main.hero`'s calls.

I would change it to veto if heroes 0.8.0 turned out not to accept `shared` either, or if `heroes add textkit` changed nothing.

## context

Besides the files in this directory (`brief.md`, `task.md`, `spec.md`, `check-output.txt`, `main.hero`, `heroes.toml`), the only other text in my context was the agent system prompt. It names the Claude Agent SDK, the working directory and the date, and gives the tool-calling instructions. No other rules, contracts, memories or documents about Heroes reached me.