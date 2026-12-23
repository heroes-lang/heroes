I couldn't write `report.md` because I only have a Read tool, so the full report is below.

# report.md

## answer

- **change**: `none`
- **edit**: `unchanged`
- **tell**: Your program is fine. The check stopped inside the package `textkit` 0.2.0, which needs heroes 0.8.0 while you have 0.7.0, so install heroes 0.8.0 (tag `v0.8.0`) and run `heroes check main.hero` again. If you must stay on 0.7.0, run `heroes add textkit` to switch to the newest `textkit` that 0.7.0 can check, then re-check, because that older version may not offer every function `main.hero` uses (`lines`, `trim`, `has_prefix`, `between`, `split_once`).
- **cause**: heroes 0.7.0 does not know the parameter mark `shared` that `textkit` 0.2.0 uses at `strings.hero:437:23`, because that package version needs heroes 0.8.0.
- **confidence**: 5
- **sections**: 1 (packages, `heroes.toml`, `heroes add`), 3 and 4 (the `TypeArg` / `Param` productions, which have no `shared` mark)

## verdict

**approve.** The tool's message names the failing file and shows it is under `heroes.packages/`, which is not the user's code. It gives the cause (a version mismatch) and both fixes: switch compilers, or run `heroes add textkit`. The spec confirms it. §4's `Param` allows only `@`, `consumes` and `lent`, so `shared` is not part of the language this compiler implements. §1 explains that `heroes.toml` pins an exact version with a `sum` and that `heroes add` writes that entry. Taken together, these lead a model to leave the files alone and send the user to one of the two fixes on the first try.

## choice_points

1. **Edit the files or leave them.** I left them as they are. The other option was editing `heroes.toml` by hand to an older `version`. That would need a `sum` I cannot know, so the entry would fail verification (§1). Editing `strings.hero` or `main.hero` would mean changing a pinned, verified package or code that has no fault.
2. **Which fix to lead with.** I led with upgrading to heroes 0.8.0, because the program was written against `textkit` 0.2.0's API. If I had led with `heroes add textkit`, it would rewrite `heroes.toml` to an older `textkit`, whose API the files I have don't show. That could swap this error for missing-function errors in `main.hero`. The tool's note offers both options and does not rank them, so the ranking is my decision.
3. **Whether `main.hero` has its own errors.** The check stopped before it reached them, so I can't confirm it is clean. I didn't go looking for unrelated problems. Another reader might "fix" style points, which would produce `changed` for no reason.

## argument

The failing location sits inside `heroes.packages/textkit@0.2.0…`, not in the user's files, and the note says outright that 0.7.0 is too old for this package version. The spec's grammar has no `shared` mark, which supports the reading that this is a newer-language feature. Editing `heroes.toml` by hand would break its `sum`, and editing the package would tamper with verified code. So the right move is to change nothing and tell the user how to fix the toolchain. I prefer the upgrade because it keeps the API the program was written for. `heroes add textkit` is the fallback, with a warning that the older API may differ. The tool's own words decided this, and the spec only confirmed it.

## prediction

About 85% of models given these files will answer `change: none`, recommend heroes 0.8.0 and/or `heroes add textkit`, and blame the version mismatch. About 10% will instead edit `heroes.toml` (for example, lowering the version) or try to edit around `shared`.

## condition

I would change to **object** if more than about 25% of models edited `heroes.toml` or the package source, or told the user that `main.hero` has a syntax error. I would change to **veto** if heroes 0.8.0 still failed on this `textkit`, or if `heroes add textkit` under 0.7.0 chose a version that broke `main.hero` while the note presented it as an equal fix.

## context

Besides the files in this directory (`brief.md`, `task.md`, `spec.md`, `main.hero`, `heroes.toml`, `check-output.txt`), only the system setup reached me: a Claude agent, the working directory path, the date, and the Read tool. No other rule, memory or document reached me.