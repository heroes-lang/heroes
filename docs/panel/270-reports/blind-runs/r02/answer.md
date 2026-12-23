I couldn't write `report.md`: the only tool I have is Read, so the whole report follows here instead.

# report.md

## answer

- **change**: `none`
- **edit**: `unchanged`
- **tell**: Your program is fine; the error is inside the package `textkit` 0.2.0, which uses syntax (`shared`) that needs heroes 0.8.0, and you are running heroes 0.7.0. Install heroes 0.8.0 (tag `v0.8.0`) and run `heroes check main.hero` again, or, if you must stay on 0.7.0, run `heroes add textkit` to pin the newest `textkit` that 0.7.0 can check.
- **cause**: The installed heroes 0.7.0 could not parse the `shared` parameter mark in `textkit` 0.2.0's `strings.hero` (line 437), because that package version needs heroes 0.8.0 or later.
- **confidence**: 5
- **sections**: 1 (`use <pkg>/module`, the `heroes.toml` catalogue, `heroes add`), 4 and 9 (the parameter marks are `@`, `consumes` and `lent`; there is no `shared`), 3 (`TypeArg`/`lent`)

## verdict

**approve**. The check's output names the file and line, says the fault is in the package and not the user's program, gives the version mismatch, and offers two concrete fixes. A model that reads it leaves `main.hero` and `heroes.toml` alone and tells the user to upgrade, on its first try.

## choice_points

1. **Edit `main.hero` or not.** The error's location is `heroes.packages/textkit@0.2.0-…/strings.hero`, not `main.hero`, so the output decided this. I also checked `main.hero` against the spec (named arguments where parameters share `str`, cells that something re-binds, `?` inside a fallible function, f-literals, the multi-line `fail(` call inside parentheses) and found nothing wrong. The other choice would be an unneeded edit that could add new errors.
2. **Edit `heroes.toml` by hand to an older `textkit`.** I decided against it. I know neither which version heroes 0.7.0 can check nor its `sum`, and §1 says `heroes add` writes the entry. A hand edit would give a version and `sum` I had guessed, which the catalogue would then fail to verify.
3. **Which fix to recommend first: upgrade heroes, or `heroes add textkit`.** The tool offers both and ranks neither, so I made this choice. I put the upgrade first because it keeps the version the program was written against. Putting `heroes add` first would move to an older `textkit` whose `strings` module might lack `lines`, `between` or `split_once`, or behave differently, and that could break the check again in `main.hero`.
4. **Whether to warn that heroes 0.8.0 may change the language `main.hero` was written in.** The spec states no version, so this is undecided. I left it out of `tell` to stay within two sentences. Adding it would be more careful but would not change the action.
5. **Whether to explain `shared`.** The spec never mentions `shared` (it has `lent`), so I treated `shared` as newer syntax, as the note says. Someone reading only the spec might instead conclude that the package is broken.

## argument

The deciding text was the tool's, not the spec's. The spec says nothing about heroes versions, the package index, or `heroes.packages/`, and it does not know `shared`. On its own it could suggest that the package is simply malformed. The error's note resolves this: it says the package needs heroes 0.8.0 and names the tag and an alternative command. Nothing points to the user's files, which are consistent with §1 and §§4–9. Because there are two fixes with no stated preference, a model must choose, but both are correct next steps and neither needs editing the files, so the first step stays right. That earns approve, not object.

## prediction

At least 85% of models given these files will answer `change: none` and tell the user to upgrade to heroes 0.8.0 or run `heroes add textkit`. At most 10% will edit `main.hero` or `heroes.toml`, for example by inventing a version or a `sum`, or by "fixing" `shared` to `lent` inside the package.

## condition

I would move to **object** if more than 25% of models edit a file (the package source, `heroes.toml`, or `main.hero`), or recommend `heroes add textkit` and the older version then breaks `main.hero`'s calls without the note having warned about it. I would move to **veto** if heroes 0.8.0 turns out not to check `textkit` 0.2.0, or `heroes add textkit` does not pick a version 0.7.0 can check, since the note would then mislead.

## context

Only the files in this directory reached me: `brief.md`, `task.md`, `spec.md`, `main.hero`, `heroes.toml` and `check-output.txt`, plus the harness's system framing (working directory, date, available tools). No other instruction, rule, contract, memory or document about Heroes reached my context.