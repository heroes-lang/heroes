I only have a Read tool, so I couldn't write `report.md`. As the brief allows, the whole report follows here.

# report.md

## answer

- **change**: `none`
- **edit**: `unchanged`
- **tell**: Your program is fine: the check stopped inside the package `textkit` 0.2.0, which is written for heroes 0.8.0, and you are running heroes 0.7.0. Install heroes 0.8.0 (tag `v0.8.0`) and run `heroes check main.hero` again. Or, if you must stay on 0.7.0, run `heroes add textkit` to get the newest version that 0.7.0 can check, then re-check, because that version may not have every function `main.hero` uses.
- **cause**: heroes 0.7.0 doesn't know the parameter mark `shared` that `textkit` 0.2.0 uses at `strings.hero:437`, because that package needs heroes 0.8.0.
- **confidence**: 4
- **sections**: 1 (packages, `heroes.toml`, `heroes add`), 4 and 9 (the `Params`/`Param` grammar, which has no `shared`), 3 (`TypeArg`, the same marks)

## verdict

**approve**. The tool's note names the cause (the version gap), where it is (the package, not the user's file) and both ways forward, with exact commands. The specification agrees with it: `Param` allows only `@`, `consumes` and `lent`, so `shared` really is foreign to the language as written. A model reading these files doesn't need to touch `main.hero` or `heroes.toml` to get it right.

## choice_points

1. **Upgrade the toolchain, or re-pin the package with `heroes add textkit`.** The tool offers both, and the specification says nothing about toolchain versions or package indexes. I chose to recommend the upgrade and leave both files alone. The other choice would rewrite `heroes.toml`'s `textkit` entry (version and `sum`) to an older release. That would be `changed`, and it could break `main.hero` if the older `textkit` lacks `lines`, `trim`, `has_prefix`, `between` or `split_once`, or names their parameters differently. I decided this, not the text.
2. **Whether to edit `main.hero` anyway.** The error is in `heroes.packages/textkit@…/strings.hero`, a downloaded and sum-verified package (§1). Editing it would break the verification, and nothing in `main.hero` triggered the error. I left `main.hero` alone. Trying to "fix" the user's code would change a file that has no fault the tool reported.
3. **Whether `spec.md` describes 0.7.0 or 0.8.0.** The spec has no `shared`, which suggests it matches the installed 0.7.0. If so, upgrading may bring language changes the spec doesn't describe, and `main.hero` might then report new errors. I mention the re-check but didn't predict any errors. That was my inference; neither text says so.
4. **Confidence 4, not 5.** The tool states the cause outright, but whether the user can upgrade, and whether `main.hero` passes under 0.8.0, is outside these texts.

## argument

The error points into a package file, not the user's program. Its note says heroes 0.7.0 is older than the 0.8.0 that `textkit` 0.2.0 needs, and it gives the fixes: use heroes 0.8.0, or `heroes add textkit` for a compatible version. Section 4's `Param` grammar (and section 3's `TypeArg`) allow no `shared` mark, which confirms that the installed language simply predates it. Changing nothing and telling the user to upgrade is the least risky choice: re-pinning edits `heroes.toml` and may remove functions the program calls. The texts lead straight to this step. The only real choice is between the two fixes the tool names, and either is a correct next step.

## prediction

At least 80% of models given these files will answer `change: none` and tell the user to upgrade to heroes 0.8.0, mentioning `heroes add textkit` as the alternative or not at all. At most 10% will edit `main.hero` or `strings.hero`. The rest will run or recommend `heroes add textkit` as the main fix.

## condition

I would move to **object** if more than 25% of models edit a file: patching `strings.hero`, rewriting `main.hero` to avoid `textkit`, or editing `heroes.toml` by hand. I would also move to object if heroes 0.8.0 turns out to reject `main.hero` in a way the note's advice didn't warn about. I would move to **veto** if `heroes add textkit` under 0.7.0 really were the only working route and the upgrade failed.

## context

Besides the files in this directory (`brief.md`, `task.md`, `spec.md`, `main.hero`, `heroes.toml`, `check-output.txt`), my context held only the system setup: that I am an agent on the Claude Agent SDK, the working directory, the date, and the Read tool's description. No other project rules, memory or documents reached me.