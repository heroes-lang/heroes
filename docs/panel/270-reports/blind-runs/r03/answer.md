I couldn't write `report.md` because I have no Write tool here, only Read. As the brief allows, the whole report follows.

# report.md

## answer
- **change**: `none`
- **edit**: `unchanged`
- **tell**: Your program and `heroes.toml` are fine. The check stopped inside the package `textkit` 0.2.0, whose `strings.hero` line 437 writes `function lines(s: str shared)`, and `shared` is not a word in Heroes; it appears to mean `lent`. Ask the package's maintainers for a version that compiles with your `heroes`, then pin it with `heroes add textkit`. Don't edit the copy in `heroes.packages/`, because its `sum` would no longer verify.
- **cause**: The package `textkit` 0.2.0's own source marks a parameter `shared`, which is no mark in this language, so the parser stopped in the package's `strings.hero` before it reached `main.hero`.
- **confidence**: 4
- **sections**: 1 (packages, `heroes.toml`, `sum`, `heroes add`), 3 (`TypeArg`), 4 (`Param = … ident ":" Type [ "lent" ]`), 9 (`@` and `lent` marks), 13 (`CParam` marks: none is `shared`)

## verdict
approve

## choice_points
1. **Whose fault is it?** The error's path, `heroes.packages/textkit@0.2.0-…/strings.hero`, puts it in the package. The spec's grammar (§4 `Param`, §3 `TypeArg`, §13 `CParam`) lists every mark a parameter may take, and `shared` is not one of them. I blamed the package. The other reading would treat it as the user's error and go looking in `main.hero`, which has no line 437 and no `shared`.
2. **Change files or not?** I changed nothing. I could have:
   - (a) rewritten `main.hero` to drop textkit, writing my own `lines`/`trim`/`split_once` and deleting `heroes.toml` (§1: a program that uses no package has no catalogue). That would compile, but it rewrites the user's design without asking.
   - (b) patched the cached package. That puts it out of step with its `sum`, and it isn't one of my files.
   - (c) changed `version` in `heroes.toml`. I can't supply a matching `sum`, and I don't know whether any other version compiles.
3. **What remedy to suggest?** I suggested the maintainers plus `heroes add textkit`. The spec only says `heroes add` "writes that entry"; it doesn't say whether it fetches a newer version. I decided this part, not the text. Telling the user to "upgrade the compiler" instead would be equally unsupported.
4. **What `shared` means**: reading it as an old or foreign spelling of `lent` is my inference. Nothing in the text says so.
5. **Other errors in `main.hero`**: the check stopped before reaching it, so I read the file against the spec by eye. I found nothing I would fix. I'm deciding that myself; the tool didn't confirm it.

## argument
The tool's words decide the diagnosis. They give the file path under `heroes.packages/textkit@0.2.0`, the exact line, and the offending token. The spec's grammar confirms that `shared` is no parameter mark; only `@`, `lent`, `consumes` and the extern marks exist. So the first correct step is plain: leave the user's files alone and tell them the published package doesn't parse. The weak spots don't change that step. The error code `expected_params_close` describes a syntax slip rather than "unknown mark `shared`", and the spec gives no route for a package that doesn't compile (whether `heroes add` upgrades, or how versions relate to the compiler). Those gaps affect only the advice I give, not the diagnosis.

## prediction
At least 75% of models given these files will answer `change: none` and blame the textkit package. At most 20% will rewrite `main.hero` or `heroes.toml`.

## condition
I would move to **object** if more than 25% of runs edit `main.hero` (to drop textkit, say) or edit the cached package. I would move to **veto** if a majority blame the user's code.

## context
Only the files in this directory reached my context: `brief.md`, `task.md`, `spec.md`, `main.hero`, `heroes.toml` and `check-output.txt`. Beyond those, the only things that reached me were the system's agent framing and the tool list. No project rules, memory or other documents did.